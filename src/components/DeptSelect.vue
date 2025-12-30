<script lang="ts" setup>
import { reactive, ref, watch } from "vue";
import { ElMessage } from "element-plus";
import type { ElTree } from "element-plus";
import { Search } from '@vben/icons';

interface DeptNode {
  id: string;
  name: string;
  deptCodeName: string;
  children?: DeptNode[];
}

interface TreeDataFrom {
  useFlag: string;
}

const props = defineProps({
  modelValue: {
    type: String,
    default: ''
  },
  deptName: {
    type: String,
    default: ''
  },
  query: {
    type: Boolean,
    default: false
  },
  placeholder: {
    type: String,
    default: '请选择部门'
  },
  readonly: {
    type: Boolean,
    default: false
  },
  leafCheck: {
    type: Boolean,
    default: false
  },
  checkbox: {
    type: Boolean,
    default: false
  },
  checkStrictly: {
    type: Boolean,
    default: false
  }
});

const emit = defineEmits(["update:modelValue", "update:deptName"]);

const filterText = ref("");
const visibleDept = ref(false);
const deptList = ref<DeptNode[]>([]);
const showDeptName = ref("");
const expandedKeys = ref<string[]>([]);
const treeRef = ref<InstanceType<typeof ElTree>>();
const loading = ref(false);

const treeDataFrom = reactive<TreeDataFrom>({
  useFlag: '1'
});

watch(() => filterText.value, (val) => {
    treeRef.value?.filter(val);
  }
);

watch(() => props.deptName, (val) => {
    showDeptName.value = val;
  }, { immediate: true }
);

const handleOpenDialog = () => {
  if (props.readonly) return;
  expandedKeys.value = [];
  visibleDept.value = true;
  getDeptList(props.modelValue);
};

const filterNode = (value: string, data: DeptNode) => {
  if (!value) return true;
  return data.name.includes(value);
};

const getDeptList = async (id?: string) => {
  loading.value = true;
  try {
    // TODO: Replace with actual API call
    // await new Promise(resolve => setTimeout(resolve, 500)); // Simulate delay
    deptList.value = [
      {
        id: '1',
        name: '总公司',
        deptCodeName: '总公司',
        children: [
          { id: '1-1', name: '研发部', deptCodeName: '研发部' },
          { id: '1-2', name: '市场部', deptCodeName: '市场部' }
        ]
      }
    ];
  } finally {
    loading.value = false;
  }
};

const handleClear = () => {
  emit("update:modelValue", "");
  emit("update:deptName", "");
  showDeptName.value = "";
  visibleDept.value = false;
  deptList.value = [];
  filterText.value = "";
};

const handleCommit = () => {
  const node = treeRef.value?.getCurrentNode() as DeptNode | null;
  if (!node) {
    ElMessage.error('请选择部门');
    return;
  }
  emit("update:modelValue", node.id);
  emit("update:deptName", node.name);
  showDeptName.value = node.name;
  visibleDept.value = false;
  deptList.value = [];
  filterText.value = "";
};
</script>

<template>
  <div class="dept-select">
    <el-input 
      v-model="showDeptName" 
      :placeholder="placeholder" 
      @click="handleOpenDialog" 
      :disabled="readonly"
      readonly
    >
      <template #append>
        <el-button :icon="Search" @click="handleOpenDialog" :disabled="readonly" />
      </template>
    </el-input>
    
    <el-dialog 
      v-model="visibleDept" 
      width="600px" 
      top="20px" 
      :modal="true" 
      :title="placeholder" 
      :close-on-click-modal="false" 
      :close-on-press-escape="false" 
      draggable
      append-to-body
    >
      <el-form size="small" :inline="true" class="filter-form">
        <el-form-item label="关键字">
          <el-input v-model="filterText" placeholder="输入部门名称过滤" clearable />
        </el-form-item>
        <el-form-item>
          <el-button @click="getDeptList()">查询</el-button>
          <el-button type="primary" @click="handleCommit">确定</el-button>
          <el-button v-if="query" type="info" @click="handleClear">清除</el-button>
        </el-form-item>
        <el-form-item>
          <el-checkbox @change="getDeptList" v-model="treeDataFrom.useFlag" true-label="1" false-label="0">只显示使用中</el-checkbox>
        </el-form-item>
      </el-form>
      
      <div class="tree-container" v-loading="loading">
        <el-tree
          ref="treeRef"
          class="filter-tree"
          :data="deptList"
          :check-strictly="checkStrictly"
          :show-checkbox="checkbox"
          :default-expanded-keys="expandedKeys"
          :props="{ label: 'deptCodeName', children: 'children' }"
          :filter-node-method="filterNode"
          highlight-current
          node-key="id"
        />
      </div>
    </el-dialog>
  </div>
</template>

<style scoped>
.dept-select :deep(.el-input__inner) {
  cursor: pointer;
}

.filter-form {
  margin-bottom: 10px;
}

.tree-container {
  height: 450px; 
  overflow-y: auto;
  border: 1px solid #dcdfe6;
  border-radius: 4px;
  padding: 5px;
}
</style>
