/**
  * @file
  * @brief
  */
/* vim: set noet ts=4 sw=4: */
/* include files */
#include "sai.h"
#include "stub_sai.h"
#include "assert.h"

/* macro definitions */
#undef  __MODULE__
#define __MODULE__ SAI_LAG

#define MAX_NUMBER_OF_LAG_MEMBERS 16
#define MAX_NUMBER_OF_LAGS 5

/* type definitions */
typedef struct _lag_member_db_entry_t {
	bool            is_used;
	sai_object_id_t port_oid;
	sai_object_id_t lag_oid;
} lag_member_db_entry_t;

typedef struct _lag_db_entry_t {
	bool            is_used;
	sai_object_id_t lag_oid;
	sai_object_id_t members_ids[MAX_NUMBER_OF_LAG_MEMBERS];
} lag_db_entry_t;

struct lag_db_t {
	lag_db_entry_t        lags[MAX_NUMBER_OF_LAGS];
	lag_member_db_entry_t members[MAX_NUMBER_OF_LAG_MEMBERS];
} lag_db;

/* function prototypes */
sai_status_t stub_create_lag(
    _Out_ sai_object_id_t* lag_id,
    _In_ uint32_t attr_count,
    _In_ sai_attribute_t *attr_list);

sai_status_t stub_remove_lag(
    _In_ sai_object_id_t  lag_id);

sai_status_t stub_set_lag_attribute(
    _In_ sai_object_id_t  lag_id,
    _In_ const sai_attribute_t *attr);

sai_status_t stub_get_lag_attribute(
    _In_ sai_object_id_t lag_id,
    _In_ uint32_t attr_count,
    _Inout_ sai_attribute_t *attr_list);

sai_status_t stub_create_lag_member(
    _Out_ sai_object_id_t* lag_member_id,
    _In_ uint32_t attr_count,
    _In_ sai_attribute_t *attr_list);

sai_status_t stub_remove_lag_member(
    _In_ sai_object_id_t  lag_member_id);

sai_status_t stub_set_lag_member_attribute(
    _In_ sai_object_id_t  lag_member_id,
    _In_ const sai_attribute_t *attr);

sai_status_t stub_get_lag_member_attribute(
    _In_ sai_object_id_t lag_member_id,
    _In_ uint32_t attr_count,
    _Inout_ sai_attribute_t *attr_list);

sai_status_t get_lag_attribute(_In_ const sai_object_key_t   *key,
                               _Inout_ sai_attribute_value_t *value, _In_ uint32_t attr_index,
                               _Inout_ vendor_cache_t *cache, void *arg);

sai_status_t get_lag_member_attribute(_In_ const sai_object_key_t   *key,
                                      _Inout_ sai_attribute_value_t *value,
                                      _In_ uint32_t attr_index, _Inout_ vendor_cache_t *cache,
                                      void *arg);


/* variable declarations */
static const sai_attribute_entry_t lag_attribs[] = {
	{ SAI_LAG_ATTR_PORT_LIST, false, false, false, true,
		"List of ports in LAG", SAI_ATTR_VAL_TYPE_OBJLIST },
	{ END_FUNCTIONALITY_ATTRIBS_ID, false, false, false, false,
		"", SAI_ATTR_VAL_TYPE_UNDETERMINED }
};

static const sai_vendor_attribute_entry_t lag_vendor_attribs[] = {
	{ SAI_LAG_ATTR_PORT_LIST,
		{ false, false, false, true },
		{ false, false, false, true },
		get_lag_attribute, (void *)SAI_LAG_ATTR_PORT_LIST,
		NULL, NULL }
};

static const sai_attribute_entry_t lag_member_attribs[] = {
	{ SAI_LAG_MEMBER_ATTR_LAG_ID, true, true, false, true,
		"LAG ID", SAI_ATTR_VAL_TYPE_OID },
	{ SAI_LAG_MEMBER_ATTR_PORT_ID, true, true, false, true,
		"PORT ID", SAI_ATTR_VAL_TYPE_OID },
	{ END_FUNCTIONALITY_ATTRIBS_ID, false, false, false, false,
		"", SAI_ATTR_VAL_TYPE_UNDETERMINED }
};

static const sai_vendor_attribute_entry_t lag_member_vendor_attribs[] = {
	{ SAI_LAG_MEMBER_ATTR_LAG_ID,
         { true, false, false, true },
         { true, false, false, true },
         get_lag_member_attribute, (void *)SAI_LAG_MEMBER_ATTR_LAG_ID,
         NULL, NULL },
	{ SAI_LAG_MEMBER_ATTR_PORT_ID,
         { true, false, false, true },
         { true, false, false, true },
         get_lag_member_attribute, (void *)SAI_LAG_MEMBER_ATTR_PORT_ID,
         NULL, NULL }
};

/* function definitions */
sai_status_t stub_create_lag(
    _Out_ sai_object_id_t* lag_id,
    _In_ uint32_t attr_count,
    _In_ sai_attribute_t *attr_list)
{
	sai_status_t status;
	uint32_t lag_db_id = 0;

	/* fast-check attribs sanity */
	status = check_attribs_metadata(attr_count, attr_list, lag_attribs,
	                                lag_vendor_attribs, SAI_OPERATION_CREATE);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "%s: Failed attributes check\n", __FUNCTION__);
		return status;
	}

	for (lag_db_id = 0; lag_db_id < MAX_NUMBER_OF_LAGS; lag_db_id++) {
		if (lag_db.lags[lag_db_id].is_used == false) {
			break;
		}
	}

	if (lag_db_id >= MAX_NUMBER_OF_LAGS) {
		fprintf(stderr, "Cannot create LAG: limit is reached\n");
		return SAI_STATUS_FAILURE;
	}

	status = stub_create_object(SAI_OBJECT_TYPE_LAG, lag_db_id, lag_id);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "Cannot create a LAG OID:0x%lX\n", *lag_id);
		return status;
	}

	lag_db.lags[lag_db_id].is_used = true;
	lag_db.lags[lag_db_id].lag_oid = *lag_id;
	for (uint32_t i = 0; i < MAX_NUMBER_OF_LAG_MEMBERS; i++) {
        lag_db.lags[lag_db_id].members_ids[i] = SAI_NULL_OBJECT_ID;
    }

	char list_str[MAX_LIST_VALUE_STR_LEN];
	sai_attr_list_to_str(attr_count, attr_list, lag_attribs, MAX_LIST_VALUE_STR_LEN, list_str);
	fprintf(stdout, "Create LAG: 0x%lX (%s)\n", *lag_id, list_str);
	return SAI_STATUS_SUCCESS;
}

sai_status_t stub_remove_lag(
    _In_ sai_object_id_t  lag_id)
{
	sai_status_t status;
	uint32_t     lag_db_id;
	
	status = stub_object_to_type(lag_id, SAI_OBJECT_TYPE_LAG, &lag_db_id);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "Cannot get LAG DB ID.\n");
		return status;
	}

	if (lag_db_id >= MAX_NUMBER_OF_LAGS) {
		fprintf(stderr, "LAG OID out of bounds: 0x%lX\n", lag_id);
		return SAI_STATUS_INVALID_PARAMETER;
	}

	if (lag_db.lags[lag_db_id].is_used != true)
		return SAI_STATUS_INVALID_PARAMETER;

	for (uint32_t idx = 0; idx < MAX_NUMBER_OF_LAG_MEMBERS; idx++) {
		if (lag_db.members[idx].lag_oid == lag_id && lag_db.members[idx].is_used == true) {
			fprintf(stderr,
			        "Attempt to delete LAG with active members would orphan them: [id: 0x%lx]\n",
			        lag_id);
			return SAI_STATUS_OBJECT_IN_USE;
		}
	}

	lag_db.lags[lag_db_id].is_used = false;
	for (uint32_t idx = 0; idx < MAX_NUMBER_OF_LAG_MEMBERS; idx++)
		lag_db.lags[lag_db_id].members_ids[idx] = SAI_NULL_OBJECT_ID;

	fprintf(stdout, "Remove LAG: %ld\n", lag_id);
	return SAI_STATUS_SUCCESS;
}

sai_status_t stub_set_lag_attribute(
    _In_ sai_object_id_t  lag_id,
    _In_ const sai_attribute_t *attr)
{
	fprintf(stdout, "%s called\n ID: %ld\n", __FUNCTION__, lag_id);
    return SAI_STATUS_SUCCESS;
}

sai_status_t stub_get_lag_attribute(
    _In_ sai_object_id_t lag_id,
    _In_ uint32_t attr_count,
    _Inout_ sai_attribute_t *attr_list)
{
	const sai_object_key_t key = { .object_id = lag_id };
	return sai_get_attributes(&key, NULL, lag_attribs, lag_vendor_attribs, attr_count,
	                          attr_list);
	return SAI_STATUS_SUCCESS;
}

sai_status_t stub_create_lag_member(
    _Out_ sai_object_id_t* lag_member_id,
    _In_ uint32_t attr_count,
    _In_ sai_attribute_t *attr_list)
{
	sai_status_t status;
	const sai_attribute_value_t *lag_oid;
	const sai_attribute_value_t *port_oid;

	/* fast-check attribs sanity */
	status = check_attribs_metadata(attr_count, attr_list, lag_member_attribs,
	                                lag_member_vendor_attribs, SAI_OPERATION_CREATE);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "%s: Failed attributes check\n", __FUNCTION__);
		return status;
	}

	/* parse attributes */
	uint32_t attr_idx;
	status = find_attrib_in_list(attr_count, attr_list, SAI_LAG_MEMBER_ATTR_LAG_ID, &lag_oid, &attr_idx);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "Failed to find LAG ID attribute\n");
		return SAI_STATUS_FAILURE;
	}

	status = find_attrib_in_list(attr_count, attr_list, SAI_LAG_MEMBER_ATTR_PORT_ID, &port_oid, &attr_idx);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "Failed to find Port ID attribute\n");
		return SAI_STATUS_FAILURE;
	}

	/* validate attrs */
	uint32_t lag_data;
	status = stub_object_to_type(lag_oid->oid, SAI_OBJECT_TYPE_LAG, &lag_data);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "Object 0x%lX is not a LAG OID\n", lag_oid->oid);
		return status;
	}

	uint32_t port_data;
	status = stub_object_to_type(port_oid->oid, SAI_OBJECT_TYPE_PORT, &port_data);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "Object 0x%lX is not a Port OID\n", port_oid->oid);
		return status;
	}

	/* find parent LAG */
	uint32_t lag_db_id;
	for (lag_db_id = 0; lag_db_id < MAX_NUMBER_OF_LAGS; lag_db_id++) {
		if (lag_db.lags[lag_db_id].is_used == true &&
			lag_db.lags[lag_db_id].lag_oid == lag_oid->oid) {
			break;
		}
	}

	if (lag_db_id >= MAX_NUMBER_OF_LAGS) {
		fprintf(stderr, "LAG OID 0x%lX not found\n", lag_oid->oid);
		return SAI_STATUS_INVALID_ATTR_VALUE_0;
	}

	/* find empty slot in db */
	uint32_t member_db_id = MAX_NUMBER_OF_LAG_MEMBERS;
	for (uint32_t idx = 0; idx < MAX_NUMBER_OF_LAG_MEMBERS; idx++) {
		lag_member_db_entry_t *entry = &lag_db.members[idx];
		if (entry->port_oid == port_oid->oid && entry->is_used == true) {
			fprintf(stderr, "Port 0x%lX is already a LAG member\n", port_oid->oid);
			return SAI_STATUS_ITEM_ALREADY_EXISTS;
		}
		if (entry->is_used == false && member_db_id == MAX_NUMBER_OF_LAG_MEMBERS) {
			member_db_id = idx;
			break;
		}
	}

	if (member_db_id >= MAX_NUMBER_OF_LAG_MEMBERS) {
		fprintf(stderr, "Cannot create LAG member: global limit is reached\n");
		return SAI_STATUS_FAILURE;
	}

	/* find empty slot in parent LAG */
	uint32_t lag_slot;
	for (lag_slot = 0; lag_slot < MAX_NUMBER_OF_LAG_MEMBERS; lag_slot++) {
		if (lag_db.lags[lag_db_id].members_ids[lag_slot] == SAI_NULL_OBJECT_ID) {
			break;
		}
	}

	if (lag_slot >= MAX_NUMBER_OF_LAG_MEMBERS) {
		fprintf(stderr, "Cannot create LAG member: LAG 0x%lX is full\n", lag_oid->oid);
		return SAI_STATUS_FAILURE;
	}

	/* finally */
	status = stub_create_object(SAI_OBJECT_TYPE_LAG_MEMBER, member_db_id, lag_member_id);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "Cannot create a LAG Member OID\n");
		return status;
	}

	lag_db.members[member_db_id].is_used  = true;
    lag_db.members[member_db_id].lag_oid  = lag_oid->oid;
    lag_db.members[member_db_id].port_oid = port_oid->oid;

	lag_db.lags[lag_db_id].members_ids[lag_slot] = *lag_member_id;

	char list_str[MAX_LIST_VALUE_STR_LEN];
	sai_attr_list_to_str(attr_count, attr_list, lag_member_attribs, MAX_LIST_VALUE_STR_LEN, list_str);
	fprintf(stdout, "Create LAG Member: 0x%lX (%s)\n", *lag_member_id, list_str);
	return SAI_STATUS_SUCCESS;
}

sai_status_t stub_remove_lag_member(
    _In_ sai_object_id_t  lag_member_id)
{
	sai_status_t status;
	uint32_t     member_db_id;
	
	status = stub_object_to_type(lag_member_id, SAI_OBJECT_TYPE_LAG_MEMBER, &member_db_id);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "Cannot get LAG DB ID.\n");
		return status;
	}

	if (member_db_id >= MAX_NUMBER_OF_LAG_MEMBERS) {
		fprintf(stderr, "LAG member OID out of bounds: 0x%lX\n", lag_member_id);
		return SAI_STATUS_FAILURE;
	}

	if (lag_db.members[member_db_id].is_used != true)
		return SAI_STATUS_INVALID_PARAMETER;
	lag_db.members[member_db_id].is_used = false;

	for (uint32_t idx = 0; idx < MAX_NUMBER_OF_LAGS; idx++) {
		for (uint32_t jdx = 0; jdx < MAX_NUMBER_OF_LAG_MEMBERS; jdx++) {
			if (lag_db.lags[idx].members_ids[jdx] == lag_member_id)
				lag_db.lags[idx].members_ids[jdx] = SAI_NULL_OBJECT_ID;
		}
	}
	fprintf(stdout, "Remove LAG Member: %ld\n", lag_member_id);
    return SAI_STATUS_SUCCESS;
}

sai_status_t stub_set_lag_member_attribute(
    _In_ sai_object_id_t  lag_member_id,
    _In_ const sai_attribute_t *attr)
{
	fprintf(stdout, "%s called\n ID: %ld\n", __FUNCTION__, lag_member_id);
    return SAI_STATUS_SUCCESS;
}

sai_status_t stub_get_lag_member_attribute(
    _In_ sai_object_id_t lag_member_id,
    _In_ uint32_t attr_count,
    _Inout_ sai_attribute_t *attr_list)
{
	const sai_object_key_t key = { .object_id = lag_member_id };
	return sai_get_attributes(&key, NULL, lag_member_attribs, lag_member_vendor_attribs,
	                          attr_count, attr_list);
}

sai_status_t get_lag_attribute(_In_ const sai_object_key_t   *key,
                               _Inout_ sai_attribute_value_t *value, _In_ uint32_t attr_index,
                               _Inout_ vendor_cache_t *cache, void *arg)
{
	sai_status_t status;
	uint32_t     db_index;

	assert((SAI_LAG_ATTR_PORT_LIST == (int64_t)arg));

	status = stub_object_to_type(key->object_id, SAI_OBJECT_TYPE_LAG, &db_index);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "Cannot get LAG DB index.\n");
		return status;
	}
	if (db_index >= MAX_NUMBER_OF_LAGS || lag_db.lags[db_index].is_used == false) {
		fprintf(stderr, "LAG OID 0x%lX not found\n", key->object_id);
		return SAI_STATUS_ITEM_NOT_FOUND;
	}

	switch ((int64_t)arg) {
		case SAI_LAG_ATTR_PORT_LIST:
			uint32_t capacity = value->objlist.count;
			uint32_t count    = 0;

			if (capacity > 0 && value->objlist.list == NULL)
				return SAI_STATUS_INVALID_PARAMETER;

			for (uint32_t idx = 0; idx < MAX_NUMBER_OF_LAG_MEMBERS; idx++) {
				sai_object_id_t member_oid = lag_db.lags[db_index].members_ids[idx];
				uint32_t        member_idx = 0u;

				if (member_oid == SAI_NULL_OBJECT_ID)
					continue;

				status = stub_object_to_type(member_oid, SAI_OBJECT_TYPE_LAG_MEMBER, &member_idx);
				if (status != SAI_STATUS_SUCCESS)
					continue;

				if (member_idx >= MAX_NUMBER_OF_LAG_MEMBERS ||
				    lag_db.members[member_idx].is_used == false)
					continue;

				sai_object_id_t port_oid = lag_db.members[member_idx].port_oid;
				if (count < capacity)
					value->objlist.list[count] = port_oid;
				count++;
			}

			value->objlist.count = count;
			if (count > capacity)
				return SAI_STATUS_BUFFER_OVERFLOW;
			break;
		default:
			fprintf(stderr, "Got unexpected attribute ID\n");
			return SAI_STATUS_FAILURE;
	}

	return SAI_STATUS_SUCCESS;

}

sai_status_t get_lag_member_attribute(_In_ const sai_object_key_t   *key,
                                      _Inout_ sai_attribute_value_t *value,
                                      _In_ uint32_t attr_index, _Inout_ vendor_cache_t *cache,
                                      void *arg)
{
	sai_status_t status;
	uint32_t     db_index;

	status = stub_object_to_type(key->object_id, SAI_OBJECT_TYPE_LAG_MEMBER, &db_index);
	if (status != SAI_STATUS_SUCCESS) {
		fprintf(stderr, "Cannot get LAG DB index.\n");
		return status;
	}
	if (db_index >= MAX_NUMBER_OF_LAG_MEMBERS || lag_db.members[db_index].is_used == false) {
		fprintf(stderr, "LAG member OID 0x%lX not found\n", key->object_id);
		return SAI_STATUS_ITEM_NOT_FOUND;
	}

	switch ((int64_t)arg) {
		case SAI_LAG_MEMBER_ATTR_LAG_ID:
			value->oid = lag_db.members[db_index].lag_oid;
			break;
		case SAI_LAG_MEMBER_ATTR_PORT_ID:
			value->oid = lag_db.members[db_index].port_oid;
			break;
		default:
			fprintf(stderr, "Got unexpected attribute ID\n");
			return SAI_STATUS_FAILURE;
	}

	return SAI_STATUS_SUCCESS;
}

const sai_lag_api_t lag_api = {
    stub_create_lag,
    stub_remove_lag,
    stub_set_lag_attribute,
    stub_get_lag_attribute,
    stub_create_lag_member,
    stub_remove_lag_member,
    stub_set_lag_member_attribute,
    stub_get_lag_member_attribute
};
